# 16 · Parallax scrolling

![The fox walks towards the cabin and back while the mountains drift behind the trees](preview.gif)

Hold **P** until the camera follows the fox. Pick a treetop and watch it pass a mountain peak. Keep walking and hold **Space**. The treetop and the peak now move together. Release **Space** to see the gap change again.

Run `make run` here or open `16-parallax.nex` on the Next. **O** walks left. The cursor keys and a joystick in socket 1 work too. Hold **T** to hide the foreground, just like in [Example 15](../15-tilemap/).

## Same cabin, different view

**CAM** counts pixels travelled around the 400-pixel trail. **SKY** shows the position of the distant panorama. Both read 000 to 399. The fraction beside SKY is the current speed of the backdrop relative to the camera.

| Normal walking · 1/2 | Holding Space · 1/1 |
| --- | --- |
| ![CAM 112 and SKY 056 with the sun still visible](tests/half.png) | ![CAM 112 and SKY 112 with the sun off the left edge](tests/full.png) |

The camera has travelled 112 pixels from the start in both pictures. Look at the cabin roof and the mountain behind it. The cabin, sign and fox occupy exactly the same screen positions. Only the backdrop and its readout differ.

Space changes the speed from that point onwards. The sky stays where it is when you press or release the key. If you start holding Space halfway through a walk, the two counters can be different even though they now advance together.

## How do we move half a pixel?

The hardware scrolls in whole pixels. The [movement code](../../shared/tilemap/parallax.h) keeps the position in half-pixels so an odd step survives a pause, a turn or a change of speed. One camera step adds or subtracts one half-pixel normally, or two with Space held. Integer division by two gives the visible position.

| Camera step | +1 | +1 | +1 | Stop | −1 | −1 | −1 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| CAM | 1 | 2 | 3 | 3 | 2 | 1 | 0 |
| Half-pixels | 1 | 2 | 3 | 3 | 2 | 1 | 0 |
| SKY | 0 | 1 | 1 | 1 | 1 | 0 | 0 |

The third forward step and the first step back cancel out. In both cases the visible sky stays at 1. The [shared walk](../../shared/tilemap/walk.h) calls the [Layer 2 scrolling code](../../shared/column_scroll.h) with a zero step on these frames, so no DMA copy is needed. The [tilemap edge](../../shared/tilemap/tile_scroll.h) still changes on every camera step.

## Why two laps?

Dividing CAM by two would put the sky at 199 just before the trail wraps, then jump straight back to 0. Instead we accumulate the signed steps from [the camera](../../shared/world.h). The foreground wraps after 400 steps. The sky reaches 200 and carries on. After 800 steps both layers show their starting positions again.

Each hardware layer has its own 320-pixel scroll offset. After those two laps, the tilemap offset is 160 and the bitmap offset is 80. The [shared scene](../../shared/tilemap/scene.h) draws the correct view even though the hardware uses different slots.

## Tests

Run `make unit` with a native C99 compiler. [The tests](tests/parallax_test.c) exercise every tile offset and half-pixel position in both modes, including idle, both directions and wrapping. A separate walk checks the camera's free movement and the two-lap return.

`make test` also runs the [JNEXT walk](tests/parallax.jds). It checks both speeds at the cabin, compares the picture after two laps with the original moving pose, and turns back using a joystick with a half-pixel still pending.
