# 37 · A fallen log

Press **4** to start by the apple tree. Hold **P** until Pip bumps into the log. Listen for one soft wooden knock, then the footsteps stop. Keep holding **P** and tap **Space** to clear it. Turn round with **O** and jump back. A Kempston joystick works too, with **fire** to jump.

![Pip jumping over the log in the wood](tests/above.png)

Try taking off a little too early. If Pip comes down on the log, the paws slide towards the nearer end and drop back to the path. You can turn away or jump again. There’s no damage and Pip can’t stand on top.

## What stops Pip?

The [drawing](../../shared/log/log_sprite.h) takes one 16 × 16 hardware sprite. Its position along the lane is fixed. Subtracting the camera position tells the Next where to draw it. Hold **T** to hide the foreground tiles and see the log and the apple stay in place.

The [collision check](../../shared/log/log.h) works in lane coordinates. Pip’s paws extend eight pixels either side of centre and the solid wood extends seven. When the centres are 15 pixels apart, the paws touch the log. The tail and the little twig can overlap safely.

[Each frame](../../shared/jump/leap.h), the game works out the next horizontal step and updates the jump height. If the step would take Pip into the wood below ten pixels, it cancels the step and clears both speed and fractional movement. That happens before the camera moves. Pip rests and the footsteps stop, even with the direction key held.

## Why does it knock just once?

The [sound check](../../shared/log/log.h) looks for the last walking step **onto** either stop. Holding the key against the log gives no further steps. Jumping and sliding off the wood are silent too. Walk away and come back to hear it again.

The [footstep player](../../shared/walk/paws.h) gives the knock priority over a paw landing on the same frame. A single byte tells the interrupt what to play. Bit 7 selects the other paw, bit 6 selects the knock and the low bits carry Pip’s stereo position. The [knock](../../shared/log/knock.h) uses five ticks of the 50 Hz CTC clock, so it lasts about 100 ms even on a 60 Hz display. The outside voices on AY 2 position the tap while the centre voice makes the hollow thud.

Press **B** to pause the music if you want to hear the difference between a footstep and a knock.

## Why ten pixels?

From a standing start, it takes two frames for the paws to rise clear. On frame 3 Pip can start moving across. With the usual [acceleration](../../shared/walk/motion.h), the paws reach the far edge on frame 35, just as they drop below ten pixels. That covers the full 30 pixels between stops without a run-up or a special jump.

Run `make run` here or launch `37-log.nex` on the Next. `make unit` exercises [both directions and every short landing](tests/meadow_test.c). `make test` also runs [the crossing and return to the apple tree](tests/meadow.jds) in JNEXT at 50 and 60 Hz.
