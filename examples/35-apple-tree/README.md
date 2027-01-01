# 35 · The first apple tree

Press **4** for the wood. Walk left with **O** until Pip is under the red apple, then press **Space** or **fire**. Walking past leaves it on the branch. Jumping for it gives you a chime, a puff among the leaves and one apple in the basket.

![Pip under the low branch](tests/underneath.png)

Try **5** and then **4** again. The [branch stays empty](tests/return.png). Press **R** away from the fruit to try again. The other three apples are still on the path. Run `make run` in this directory or open `35-tree.nex` on the Next.

## Keeping the fruit on its branch

The distant wood moves at half speed. Drawing the tree there would let the apple drift away as the camera moves. Instead the tree is part of the same foreground tilemap as the path. The apple is an ordinary hardware sprite.

[The tree](tree.h) starts at tile column 257. The stem sits 16 pixels into the drawing, so the centre of the apple is at **257 × 8 + 16 = 2,072** along the lane. The display scrolls the tiles by the camera offset and [the sprite code](../../shared/meadow/meadow.c) subtracts the same offset from the apple position. At shortcut 4 the camera is at 1,984, putting the apple at screen X 88.

## When does a jump count?

[The pickup test](../../shared/meadow/meadow.h) checks the same ten-pixel horizontal reach for all four apples. The third uses [Example 29’s jump rule](../../shared/jump/jump.h). Its bottom is 36 pixels up, so its centre is 44 pixels above the path. Pip reaches 28 pixels above the paws. Once the paws are 16 pixels up, the apple is within reach. The [puff](../../shared/pickup/pickup.h) starts at the same raised position.

## Fitting the tree into the tilemap

The Copper switches from the fixed sky to the scrolling foreground at picture row 120. The path starts at 192. That leaves **72 pixels**, or nine tile rows.

[The drawing](tree.inc) is nine tiles across as well. It would take 81 patterns to store the full square. [The packer](../../shared/undergrowth/pack_tree.c) skips empty cells outside the outline, especially beside the trunk. [The Next](../../shared/undergrowth/plant_tree.h) follows that outline to put the remaining 47 tiles in the lane. They occupy slots 145–191, just after the 17 temporary scrolling tiles. The tree uses no sprite slots.

## Tests

- `make unit` checks [the edges of Pip’s reach](tests/meadow_test.c) and walks the lane both ways, picking three apples on foot and jumping for the fourth on the return trip.
- `make test` also runs [JNEXT at 50 and 60 Hz](tests/meadow.jds). It checks the approach, collection, return, reset and the tree scrolling past the edge of the screen.
