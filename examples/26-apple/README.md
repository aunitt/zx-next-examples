# 26 · Collect the apple

Hold **P** to walk right. Watch **HIT** as the fox passes the signpost. Keep going past the cottage until the fox reaches the red apple. You should see a puff of sparks, hear the two-note chime and see **APPLE** change from **0** to **1**.

![The fox approaches the red apple on the path beyond the cottage](tests/approach.png)

Turn around with **O** and walk back through the same spot. The apple stays gone and the chime stays silent. Walk clear and tap **R** to put it back. You can also start by going left and find it from the other side.

Run `make run` here or launch `26-apple.nex` on a Next with **core 3.03.03 or later** for the owl blitter. The cursor keys, joystick and [earlier controls](../25-birdsong/) still work. **B** pauses the tune, **C** plays the chime by hand and **D** plays the bird.

## Why does the sign count as a hit?

The Next sets bit 0 of [sprite status port $303B](https://wiki.specnext.dev/NextPort%3A%24303B) when opaque pixels of two sprites overlap. Reading the port clears the flag. It tells us that *some* pair touched, without identifying either sprite.

| Display | What it tells you |
| --- | --- |
| **HIT** | The hardware flag, sampled once after each picture. The fox can overlap the sign, the apple or even the puff. |
| **APPLE** | Whether the fox has collected the apple since the last reset. Walking past the sign leaves this alone. |

## How does the game decide?

The apple is at pixel **388** on the [400-pixel loop](../../shared/world.h). It starts just outside the 320-pixel view. The camera changes where we draw it, but its position on the path stays fixed.

Both the fox and the apple stand on the ground, so the [pickup rule](../../shared/pickup/rules.h) only needs the horizontal distance between their centres. Take the shorter way round the loop. For instance, at pixel 2 the fox is 14 pixels from the apple, even though subtracting the two positions gives 386.

At **10 pixels or less** the fox collects the apple. This keeps the reach the same through every walking pose. Only the change from available to collected requests the [AY chime](../../shared/owl/chime.h). A press of **R** while still in reach is ignored, so holding the key cannot keep awarding the same apple.

## Where does the puff come from?

[The drawing code](../../shared/pickup/pickup.h) reuses the apple's sprite slot. It swaps the 16×16 apple for [three drawings](../../shared/pickup/art.h) at double size, each held for five frames. The puff rises from the pickup point as it spreads, then the slot becomes invisible. The fox stays in front. The main loop keeps walking and scrolling throughout.

## Try the tests

- `make unit` runs [native C tests](tests/pickup_test.c) for the reach boundary, world wrap, both directions, puff duration and reset key.
- `make test` also runs [a JNEXT walk](tests/flight.jds) at 50 and 60 Hz. It checks the pictures and counts chime attacks on AY 1. Walking back earns nothing. Resetting and collecting again earns exactly one more chime.
