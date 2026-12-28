# 01 · Bouncing ball

![Hardware sprite bouncing off all four edges in JNEXT](preview.gif)

The ball moves two pixels along each axis every refresh. The black Spectrum screen stays exactly the same throughout. The FPGA draws the sprite over it, so moving the ball leaves no trail.

[Source](ball.c) · [Build and run](../../README.md#build-and-run) · [Emulator test](tests/bounce.jds)

Run `make run` here to try the demo in JNEXT. On the Next, open `01-ball.nex` in the Browser.

## Follow one frame

1. **Load the picture once.** In `load_ball`, each digit in the 16×16 drawing becomes a palette index by subtracting `'0'`. Index 0 is transparent. The other eight entries shade the ball from deep blue to white. Each pixel takes one byte, so pattern 0 uses 256 bytes of dedicated sprite memory.
2. **Enable the border area.** NextReg `$15` enables sprites and lets them cover the 32 pixels around each side of the 256×192 Spectrum display. The sprite area starts at (0, 0) and ends at (319, 255).
3. **Wait for the raster.** Line 0 is the first line of the Spectrum picture. Its 192 lines and the 32 visible lines below it finish just before line 224. We poll NextReg `$1F` for that line, leaving any current occurrence first. This works with interrupts disabled and needs no ROM interrupt handler. A 60 Hz display moves the ball faster than a 50 Hz display.
4. **Bounce.** The coordinates locate the top-left pixel. Subtracting 16 from each dimension gives limits of 304 and 240. The starting coordinates and limits are even, so the two-pixel steps land exactly on each edge. With arbitrary step sizes you would need to handle overshoot.
5. **Move sprite 0.** Write its slot number to port `$303B`, then send the following four bytes to port `$57`. The pattern stays in sprite memory.

| Attribute | Value at the right edge | Meaning |
| --- | --- | --- |
| 0 | 48 | Low eight bits of X |
| 1 | 208 | Y |
| 2 | 1 | High bit of X, giving 256 + 48 = 304 |
| 3 | 128 | Visible, pattern 0, no fifth attribute |

**Experiment.** Change the third attribute in `show_ball` to zero and run `make run`. Watch what happens as the ball crosses X = 255. Then try `make test`. The position in RAM can still be right even when the picture is wrong.

## How the tests work

The baseline is JNEXT 1.5.46 in its default core 3.02.03 mode. No 3.03 features, external graphics, ROM or SD card are needed. Physical hardware is unverified.

The [script](tests/bounce.jds) reads the frame count, position and direction through the build’s symbol map. It checks the ninth X bit, each turn and the step after it. The following positions are in sprite coordinates. JNEXT saves each logical pixel as a 2×2 block in the 640×512 PNG.

| JNEXT frame | Position | Reference |
| ---: | --- | --- |
| 23 | (272, 240) | [Bottom](tests/bottom.png) |
| 39 | (304, 208) | [Right](tests/right.png) |
| 143 | (96, 0) | [Top](tests/top.png) |
| 191 | (0, 96) | [Left](tests/left.png) |

ImageMagick compares every rendered pixel with the reviewed references. A traditional `.scr` comparison would see only black. For intentional artwork changes, inspect the new PNGs in `build/` before replacing any references. The animated preview samples every second JNEXT frame across a complete 4,560-refresh cycle at 50 Hz.

## Hardware references

[Sprite patterns and attributes](https://wiki.specnext.dev/Sprites) · [Sprite layers](https://wiki.specnext.dev/NextReg%3A%2415) · [Raster line register](https://wiki.specnext.dev/NextReg%3A%241F)
