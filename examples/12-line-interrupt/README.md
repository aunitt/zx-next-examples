# 12 · Line interrupts

![Foxglove Lane playing with 40 elapsed frames and no missed updates](tests/playing.png)

[Example 10](../10-ay-tune/) reads the raster position over and over until it reaches line 224. Here the CPU executes `HALT` between updates. The Next wakes it with a line interrupt once per video frame. Both versions play **Foxglove Lane** using the same [player](../../shared/foxglove.h) and [score](../../shared/foxglove_score.h).

## Try it

Run `make run` here or open `12-interrupt.nex` in the Next's Browser. This example uses the Next's hardware interrupt mode 2 (IM 2).

1. Let the eight bars play through. **Elapsed frames** counts interrupts since startup or the last clear. **Missed** should stay green at zero.
2. Press **Space**. The music and cursor stop, but the elapsed count keeps increasing. Press **Space** to resume.
3. Press **S** once. The main loop waits four frames for its next update. The AY holds its current settings a little longer and **Missed** turns red at 3. Holding the key only triggers one skip.
4. Press **C** to clear both counters. The missed count returns to green. Elapsed frames start counting again immediately, even if you hold **C** down. This works while playing or paused.
5. Press **R** to restart the tune. The counters keep their totals. **1**, **2** and **3** toggle the lead, pluck and bass as in Example 10.

![Three skipped updates after a single press of S](tests/skipped.png)

## What wakes the CPU?

Follow [interrupt.c](interrupt.c) from `main()`. We disable maskable interrupts while setting up the player, then call [`start_frame_clock()`](../../shared/line_interrupt.h).

- **Choose one source.** Mask the interrupt sources in NextRegs `$C4–$C6` while setting up. We only need the line interrupt. Enabling the regular ULA interrupt as well would require another handler.
- **Point the CPU at the handler.** In IM 2 the CPU combines the high byte in its I register with a vector supplied by the Next. The result points to a two-byte handler address. With a zero prefix in [NextReg `$C0`](https://wiki.specnext.dev/NextReg:$C0), the line vector is zero. We reserve 32 bytes at a 256-byte boundary. Here we only need the first entry. z88dk's `im2_init()` and `im2_install_isr()` set it up.
- **Set the line.** [NextRegs `$22` and `$23`](https://wiki.specnext.dev/NextReg:$22) hold the high bit and low byte of 224. Clear any stale line request and enable the line source in [`$C4`](https://wiki.specnext.dev/NextReg:$C4). The request begins during horizontal blanking just before the selected line, so polling and interrupts can start work at slightly different points within a frame.

The handler increments a private frame clock. **C** only clears the two counters in the main loop, so the clock keeps running and the tune stays in time. z88dk's `IM2_DEFINE_ISR` saves and restores registers and finishes with `EI` and `RETI`. The main loop handles the keyboard, writes to the AY and draws the screen. The tempo still follows the display refresh rate, so the tune plays faster at 60 Hz than at 50 Hz.

## Why check before HALT?

A frame can arrive while we draw. If we always halted first, we would sleep through the chance to use that frame. `wait_for_frame()` checks the counter first and returns straight away if enough frames have elapsed.

The counter is `volatile` so the compiler reads it from memory. The Z80 needs several instructions to read all four bytes, so we briefly disable interrupts with `DI` during the check. If we need to wait, the three instructions stay together.

```asm
ei       ; maskable interrupts can be accepted after the next instruction
halt     ; wait here, even if the request was already pending
di       ; after the handler returns, protect the next counter read
```

## What counts as missed?

If the previous update saw frame 100 and the next sees 104, the main loop uses frame 104 and adds `104 - 100 - 1 = 3` to **Missed**. It advances the tune once, so you can hear the delay. Unsigned subtraction also works across counter wrap. This counts updates skipped between serviced interrupts. It cannot detect interrupts the hardware never delivered. Try the same **S** key in [Example 13](../13-ctc-music/) to hear what changes when a timer advances the music.

Run `make test` here. The [JNEXT script](tests/controls.jds) checks the interrupt settings, lets a full 768-frame loop play, then pauses, restarts and holds **S**. It checks that **C** clears both counters while playing and paused, that holding the key only clears once and that the display matches the screenshots.
