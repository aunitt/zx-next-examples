# 03 · Player movement

![A fox walks right, stops when both controls light up, walks left, blinks and returns to the centre](preview.gif)

**Hold O to walk left or P to walk right.** The cursor keys and a Kempston joystick on socket 1 also work. Release to stop immediately. Press both directions and the fox stands still. Leave it alone for a couple of seconds and watch it blink.

[Program](player.c) · [Movement](../../shared/movement.h) · [Input and animation](../../shared/controls.h) · [Input indicators](../../shared/keycaps.h) · [JNEXT script](tests/player.jds) · [Setup](../../README.md#build-and-run)

## Try it

In this directory run `make run`. On macOS, if JNEXT is outside your PATH, run `make run JNEXT=/Applications/jnext.app/Contents/MacOS/jnext`. You can also open the compiled `build/03-player.nex` in JNEXT or load it on a Next. No artwork files are needed at runtime.

For a gamepad in JNEXT, select the controller as the input source for joystick 1. The demo selects Kempston 1 for the first socket unless it already uses Mega Drive 1. Both modes report directions through port `$1F`. The second socket and video settings keep their original values.

## Follow one refresh

1. **Read the controls.** Bits 0 and 1 of keyboard row `$DFFE` correspond to P and O. A pressed key reads as zero. Invert the row and the bits now line up with the Next cursor keys and Kempston directions. The code also recognises Caps Shift + 5 and Caps Shift + 8.
2. **Combine the inputs.** A bitwise OR lets any source request a direction. Two devices asking for right still produce one step. Opposite directions cancel, even across devices.
3. **Move or idle.** The fox moves one pixel per refresh. The limits are X = 0 and X = 288 because the 2× sprite is 32 pixels wide on a 320-pixel display. At a wall the fox waits for you to move away. Changing direction resets the animation immediately.
4. **Draw the result.** Sprite 0 uses one of eight walking poses for four refreshes at a time. When idle it faces you and blinks for six refreshes out of every 128. Sprites 1 and 2 show the input. Watch the key light up even when the fox is blocked at an edge.

| Left bit | Right bit | Result away from an edge |
| --- | --- | --- |
| 0 | 0 | Idle |
| 0 | 1 | Walk right |
| 1 | 0 | Walk left |
| 1 | 1 | Idle, both indicators lit |

The [fox](../../shared/fox.h), [sprite routines](../../shared/fox_sprite.h) and [sunset](../../shared/scenery.h) are shared with [Example 02](../02-walking-character/). Compare the two main loops to see how player input replaces the automatic turns.

## Test the controls without a controller

Run `make test`. The [script](tests/player.jds) presses and releases keys and changes the joystick state at specific frames. It reads the position, direction and pose from the emulator. The two joystick pictures are compared against the **same** reference images as the keyboard pictures. This also checks the mirror flag and key indicators.

The preview is a JNEXT recording at 50 Hz. It uses P, then both keys, then O. The final walk back to the centre uses joystick 1. The tests exercise emulated input. The 2× version still needs a hardware test.

## References

[Keyboard matrix](https://wiki.specnext.dev/Keyboard) · [Extended cursor keys](https://wiki.specnext.dev/Extended_Keys_0_Register) · [Joystick modes](https://wiki.specnext.dev/NextReg%3A%2405) · [JNEXT input scripting](https://www.jnext.es/user-guide/06-debugger/scripting/07-keys-joysticks-and-host-keys.html)
