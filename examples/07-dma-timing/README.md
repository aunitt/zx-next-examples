# 07 · Timing memcpy and DMA

![The fox walks one lap. The selected shortcut turns gold and the CPU and DMA readings remain visible.](preview.gif)

How much time does it take to bring one new column of the landscape on screen? Walk past the cabin from [Example 06](../06-longer-loop/) and switch copying methods as you go.

[Program](timing.c) · [CTC stopwatch](../../shared/ctc.h) · [Column scrolling and DMA commands](../../shared/column_scroll.h) · [Timing badges](meter.h) · [JNEXT monitor](watch.jds) · [Tests](tests/timing.jds)

## Try it

Run `make run` here or `make run EXAMPLE=07-dma-timing` from the [repository root](../../README.md#build-and-run). This example starts JNEXT in experimental core 3.03.03 mode. On the Next, open `07-timing.nex` in the Browser.

1. Hold **P** to walk right. The gold **M** means the CPU is copying with `memcpy`. The left badge shows the last measured time in CTC ticks.
2. Keep walking and tap **D** to switch to DMA. Read the right badge. A smaller count means a quicker exchange. The fox still takes one step per refresh.
3. Release **P** to freeze both readings. A dash pair means that method has no sample yet. Walk back with **O** and tap **M** to switch back. The cursor keys and a Kempston joystick on socket 1 also control movement.

## What the timer measures

The Layer 2 hardware scrolls the picture. For each step we exchange a visible column with one of 80 hidden columns. Both methods copy exactly 768 bytes in the same order.

```c
memcpy(saved,  screen, SCENE_HEIGHT);
memcpy(screen, strip,  SCENE_HEIGHT);
memcpy(strip,  saved,  SCENE_HEIGHT);
```

In [timing.c](timing.c), `main()` calls `ctc_init()` once. Each step then runs these three lines in `swap_columns()`.

```c
ctc_start();
exchange_columns();
elapsed = ctc_stop();
```

The [timer helpers](../../shared/ctc.h) use plain `inline`. In this build ZSDCC puts the timer instructions directly in `swap_columns()`. The measurement includes the call to `exchange_columns()` and, on the DMA path, all three calls to `dma_copy()`.

Both paths include address calculations, switching and restoring the MMU pages and copying the columns. The one-time device configuration, frame wait, input, scroll registers, fox and badges are outside the measurement.

The [counter/timer circuit](https://wiki.specnext.dev/CTC) counts down. Channel 0 at port `$183B` runs in timer mode with interrupts disabled. Writing `$27` resets it and requests a time constant. Writing zero then starts a 256-count period. Each tick takes 256 master clocks. If the counter reads 190, 66 ticks have elapsed. The subtraction in C gives the same result by wrapping to an unsigned byte.

At a nominal 28 MHz, one tick takes about 9.14 microseconds. The counter wraps after about 2.34 ms. Keep the timed region short. A longer measurement would need a slower sampling strategy or a second counter to count wraps.

## Results on the Next and in JNEXT

We measured one column exchange on a physical Spectrum Next KS3 running core 3.03.03 and in JNEXT 1.5.46 using its experimental 3.03.03 mode. The times in parentheses are estimates at 28 MHz.

| Method | Physical KS3 | JNEXT |
| --- | ---: | ---: |
| M · CPU (`memcpy`) | 66 ticks (603 µs) | 66 ticks (603 µs) |
| D · DMA | 22 ticks (201 µs) | 19 ticks (174 µs) |

On the KS3, DMA completed the exchange in one third of the time `memcpy` took. That frees up 44 ticks (about 402 µs) per step for other work. The fox still moves one pixel per refresh.

The CPU readings matched. DMA took three more ticks on the KS3 than in JNEXT. Compare the counts on your own machine. The timer measures whole ticks and the master clock depends on video timing.

## How the copies differ

For this build ZSDCC emits a Z80 `LDIR` instruction for each constant-size `memcpy`. The CPU performs each byte transfer.

[DMA](https://wiki.specnext.dev/DMA) has two ports. We configure both for incrementing memory addresses, with two clocks for a read and two for a write. [dma_copy()](../../shared/column_scroll.h) sends the source, length and destination to the DMA controller through I/O port `$6B`, then loads and enables it. In continuous mode the CPU waits for the controller to finish. The next copy can safely reuse the same temporary buffer.

## Watch it in JNEXT

`make run` loads the linker map and [watch.jds](watch.jds). Look in the debugger’s Script tab or the terminal. Every 25 frames the script reads `mem[@memcpy_ticks]` and `mem[@dma_ticks]`. Zero means there is no reading yet. The active method is `mem[@use_dma]` (0 for CPU, 1 for DMA).

```text
CTC ticks  memcpy 66  DMA 19   |   Approx us  memcpy 603  DMA 174
```

Run `make test` for two forward laps and one reverse lap. [The debugger script](tests/timing.jds) also checks each CTC measurement against the emulator’s master-cycle count between the start write and the timer read. It checks for counter wrap, restored MMU mappings and one sample per step. The two methods must show the same scenery at the cabin. Once the badges contain live numbers, the screenshot comparisons stop just above them so a change in timing alone won't break the visual tests.
