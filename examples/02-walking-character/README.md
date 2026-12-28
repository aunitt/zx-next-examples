# 02 · Walking character

![An orange fox in a turquoise scarf walks along a mountain path, turns to look at the viewer and walks back](preview.gif)

Watch the fox’s feet and scarf. At the far edge the fox turns towards you for ten refreshes, then the Next mirrors the same eight walking poses for the return journey.

[Program](walk.c) · [Sprite code](../../shared/fox_sprite.h) · [Pixel art](../../shared/fox.h) · [Background](../../shared/scenery.h) · [Emulator tests](tests/walk.jds)

## Try it

From this directory, run `make run` to build and open the demo in JNEXT, or `make test` to check one round trip. See the [setup instructions](../../README.md#build-and-run) for the tools and the macOS command. On the Next, open `02-walk.nex` in the Browser. The program loops until you reset or close the emulator.

## How it works

**Load the shared fox once.** Each drawing in [fox.h](../../shared/fox.h) is made of sixteen strings of sixteen digits. C joins adjacent strings. Subtracting `'0'` gives a palette index for each pixel. Index zero is transparent. The ten 8-bit patterns use 10 × 256 = 2,560 bytes of sprite memory. This demo uses the first nine. [Player movement](../03-player-movement/) also uses the blink. Only sprite 0 is visible.

**Change the pose as the fox moves.** The fox advances one screen pixel per refresh. Every four pixels the program selects the next pattern. After 32 pixels the two-step cycle repeats. Pattern 8 is the front view, shown when the fox turns at each end of the path.

**Use the fifth attribute.** The [bouncing ball](../01-bouncing-ball/) used four sprite attribute bytes. Here, bit 6 of the fourth byte tells the Next to expect a fifth. That byte sets both axes to 2× magnification, so each source pixel becomes a 2×2 square. A 16×16 drawing now occupies 32×32 pixels.

**Turn at X = 288.** The rightmost position is 320 − 32 = 288. Positions from 256 to 288 need the ninth X bit. That bit shares the third attribute byte with the horizontal mirror flag.

| Position | Third attribute | What you see |
| --- | --- | --- |
| X = 128, walking right | `0x00` | Original artwork |
| X = 288, turning | `0x01` | Front view at the right edge |
| X = 287, walking left | `0x09` | Mirrored artwork with the ninth X bit set |
| X = 128, walking left | `0x08` | Horizontally mirrored artwork |

The [sprite attribute reference](https://wiki.specnext.dev/NextPort%3A%24xx57) covers all five bytes.

## The scenery

[scenery.h](../../shared/scenery.h) draws a static sunset into a [320×256 Layer 2 bitmap](https://wiki.specnext.dev/Layer_2) before the walk starts. The bitmap occupies banks 9–13. Each column is 256 bytes long. The code maps 32 columns at a time into the 8 KiB window at `$4000`, then restores the previous mapping. The walk loop only updates sprite attributes.

## Experiments

- Change `TURN_FRAMES` from 10 to 25 and watch the fox wait for half a second on a 50 Hz display.
- Remove the `MIRROR_X` flag in [`show_fox`](../../shared/fox_sprite.h). This affects examples 02 and 03. The fox will slide backwards on the return journey. Check which screenshot fails.
- Comment out the call to `draw_scenery(STILL_SCENE)` to isolate the sprite against black.

## What the tests check

JNEXT starts the test clock at the first step, so the time spent preparing the scene can vary. The test follows the fox through both turns and the first step of the next lap. It checks coordinates, direction, pose and five complete pictures. The two captures at X = 128 show the same pose facing opposite ways.

The preview contains one 594-refresh cycle captured in JNEXT at 50 Hz. The program needs no SD card, external artwork or core 3.03 features. The 2× version still needs a hardware test.
