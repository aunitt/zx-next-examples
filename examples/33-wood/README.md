# 33 · Into the wood

Press **2** and walk right with **P**. Small bushes appear between the pines, then saplings. Look through the branches as the taller trees pass in front of the sun. Turn back with **O** and the sunset comes into view again.

![Pip walking past the first trees at sunset](tests/middle.png)

Run `make run` here or open `33-wood.nex` on the Next. The cursor keys and Kempston work too. Jump with **Space** or **fire**. The four apples are still on the ground. **R** between apples resets the basket, **B** pauses the music, **C** plays the chime and **D** plays the bird call.

## Take a shortcut

Tap a number to try a particular stretch without walking there first. Try **3**, walk left for a few seconds, then press **3** again and walk right.

| Key | Where Pip lands | Camera X |
| --- | --- | ---: |
| **1** | Outside the cottage | 0 |
| **2** | In the open meadow, before the first bushes | 576 |
| **3** | Among the first trees | 1,216 |
| **4** | Under the canopy, just beyond the third apple | 1,984 |
| **5** | At the far fence | 2,880 |

A shortcut puts Pip on the ground at rest and keeps the basket as it was. It skips any apples along the way. **Caps Shift + 5** still means left.

## A landscape you can retrace

Hold **T** to hide the foreground tiles or **M** to hide Layer 2. The sun and stars are still on the fixed tilemap. They disappear behind the opaque parts of the new Layer 2 picture. Both the mountains and the trees move half as fast as the path. This example fixes that ratio so the wood always begins at the same place. Example 32 retains the **F** speed comparison.

[The route](../../shared/wood/route.h) uses the camera position divided by two to find the leftmost background column. Different parts of a single screen can come from different places.

| Background X | What to draw | Where to read it |
| --- | --- | --- |
| 0–607 | The familiar 400-column panorama, repeating | Banks 31–37 |
| 608–927 | One screen of increasingly tall trees | Banks 20–24 |
| 928 onwards | A repeating 384-column wood | Banks 25–30 |

[The painter](../../shared/wood/paint.c) runs on the build machine. It draws complete tree crowns, branches and scattered bushes. At startup the Next fills gaps in the entrance with the corresponding columns of the original hills. A special marker means “keep this part of the hills”. A transparent pixel in the hills still shows the sunset. [The Copper](../../shared/wood/shade.h) gradually changes the border bands as the wood fills the view.

[The scrolling code](../../shared/wood/wood.h) reuses the column leaving the display for the one coming in. One DMA transfer copies 256 bytes on each whole background step. Keeping the source pictures intact means turning round needs no history of the walk.

## Changing places in ten frames

A shortcut needs 320 new columns. The Next prepares a spare Layer 2 screen over ten frames, copying two blocks of 16 columns per frame while the music and bird call can continue. The two screens use banks 9–13 and 38–42. On the next frame boundary we switch screens, reset both offsets and refill the foreground from the same 6,800-byte map as [Example 32](../32-lane/).

To move a shortcut, edit `stops_along_lane` in [route.h](../../shared/wood/route.h). Use a camera X divisible by 32. At half speed that aligns the source with a 16-column block, so one transfer never crosses an 8 KiB page. Choose a landing spot clear of the apples.

## Tests

- `make unit` runs [native checks](tests/meadow_test.c) for the bank layout, shortcut alignment and every visible column while walking in both directions from each stop.
- `make test` also runs [JNEXT at 50 and 60 Hz](tests/meadow.jds). Compare the same trees [walking right](tests/middle.png), [walking left](tests/return.png) and [using 3](tests/shortcut.png). The basket and Pip change while the background stays put.
