# 36 · A taller apple tree

Press **4** to meet the tree. Walk left with **O** until Pip is under the apple, then jump with **Space** or **fire**. Hold **T** to hide the whole tree and see the slower wood behind it. The apple stays visible because it is a sprite.

![Pip and the apple under one broad crown](tests/tree.png)

Try **3**, then hold **P**. Watch the last glimpse of sunset disappear and the tree come in from the right. Turn back with **O** to see the sun and stars again. **1** takes you straight home. Run `make run` in this directory or launch `36-canopy.nex` on the Next.

## Where did the extra height come from?

In [Example 35](../35-apple-tree/), the Copper switched from a fixed sky to the scrolling path at picture row 120. That left only 72 pixels above the ground at row 192. This tree reaches up another seven tile rows. Its [crown](../../shared/canopy/crown.inc) and [lower branches, trunk and roots](../../shared/canopy/tree.inc) form one 128 × 128 drawing.

The Next still displays one 40 × 32 tilemap. [The program](../../shared/meadow/meadow.c) chooses how to display the first 15 rows of it each frame.

| Picture rows | Meadow and entrance | Deep wood |
| --- | --- | --- |
| 0–63 | Fixed sky behind Layer 2 | Transparent tiles |
| 64–119 | Fixed sky behind Layer 2 | Scrolling crown in front of Layer 2 |
| 120–255 | Scrolling path and plants | Scrolling lower branches, trunk and path |

Layer 2 moves at half speed. Its solid woodland starts at column 928, so at camera X **1,856** the trees hide the entire sky. The [switch](../../shared/canopy/canopy.h) replaces the sky tile numbers with an empty stretch of foreground. The crown starts at X **2,256**, leaving 80 pixels before it enters the 320-pixel view. Going back, the program restores the 600 sky tile numbers saved in the gap between the map and the path artwork in bank 5. The sky drawings never move.

## Keeping the two halves together

[The packer](../../shared/canopy/pack_canopy.c) puts seven rows of 400 tile numbers at the start of bank 7. Halfway through the first 8 KiB page, it puts the crown patterns. [NextReg $6F](https://wiki.specnext.dev/Tile_Definitions_Base_Address_Register) selects bank 7 with bit 7 and counts the offset in 256-byte units. Here that gives `$80 + $10 = $90`.

The Copper still switches to the path patterns in bank 5 at row 120. In the wood both halves use the same palette, layer order and horizontal offset. They also share [the code that joins two partial tiles at the screen edges](../../shared/tilemap/tile_scroll.h). Patterns 121–127 in bank 7 are scratch space for those seven rows.

After the beam passes the crown, the CPU prepares its edge for the next frame. It can see both the tile numbers and the patterns by temporarily mapping page 14 into MMU slot 2. After the frame interrupt it prepares the path edge as before. A shortcut refills both views at the destination.

## Tests

- `make unit` [decodes the packed page](tests/meadow_test.c), checks every pixel against the drawing and verifies that the sky is hidden and the first screen of crown tiles is empty at the switch.
- `make test` also [walks through the switch in both directions](tests/meadow.jds) in JNEXT at 50 and 60 Hz. It checks the timing of both updates, the restored sky, the jump and the pickup.
