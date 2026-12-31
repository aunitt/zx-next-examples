# 28 · Acceleration and braking

Hold **P** to walk right and release it just before the signpost. How close can you stop? Tap **V** to switch from **RAMP** to **SNAP**, walk back with **O** and try again. SNAP gives you the instant response of [Example 27](../27-footsteps/). Both modes have the same top speed of one pixel per video frame.

Run `make run` here or launch `28-move.nex` on a Next with **core 3.03.03 or later** for the owl blitter. The cursor keys and joystick work too. **B** pauses the tune so you can hear the individual steps.

## Watch a turn

In RAMP, go straight from **P** to **O**. The keycaps show what you press. The [meter](meter.h) shows how fast the fox is moving and in which direction. Here the left key is down, but the fox is still travelling right. As the fox brakes, the lights shrink towards the centre. They grow out to the left when the fox turns.

![The O key is lit while the velocity bar still points right](tests/brake.png)

| Action in RAMP | Frames | At 50 Hz | At 60 Hz |
| --- | ---: | ---: | ---: |
| Hold a direction from rest to full speed | 8 | 160 ms | 133 ms |
| Release at full speed and coast to rest | 6 | 120 ms | 100 ms |
| Press the opposite direction at full speed and brake to rest | 3 | 60 ms | 50 ms |

On the fourth frame of a full-speed reversal the fox takes its first step the other way. If you were moving more slowly, braking takes less time. In SNAP you can reverse or stop in one frame.

## How can a sprite move less than a pixel?

The [movement code](../../shared/walk/motion.h) counts in 24ths of a pixel. We chose 24 because 8, 6 and 3 all divide into it. Holding a direction adds 3 units of speed per frame, letting go takes away 4 and braking takes away 8. We clamp at zero when slowing down so the fox cannot drift backwards.

We carry the fraction between frames and round the total distance up. Even a one-frame tap moves the fox one pixel. Over the first four frames the speeds are 3, 6, 9 and 12. Together they make 30 units, so the fox has moved two pixels by the time the meter reaches half speed. At rest we clear the fraction.

The [world and camera](../../shared/world.h) still receive a step of −1, 0 or +1. Each walking pose now lasts four **pixels**. Between pixels the fox holds the pose, even during the brief stop in a turn. The [paw sounds](../../shared/walk/contact.h) follow the animation, so they naturally spread out as the fox slows. Standing still starts the idle and blink timing again.

## Try the tests

- `make unit` checks [taps, turns, both directions, mode changes and full laps](tests/motion_test.c) with a native C compiler.
- `make test` also runs a [scripted walk](tests/flight.jds) in JNEXT at 50 and 60 Hz. It checks the position, velocity, poses and paw sounds, compares six views at each rate and checks the older-core message.
