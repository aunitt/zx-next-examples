# 34 · Woodland undergrowth

Press **3** and walk left with **O** to see the last few pines. Turn round with **P**. Look for the ferns moving past the slower bushes behind them. As Pip goes deeper into the wood, the sunset fades out of the border.

![Pip between a patch of mushrooms and a tree root](tests/wood.png)

Press **4** to go straight under the canopy. Tap **G** for [the coloured bands from Example 33](tests/bands.png), then tap **G** again to [switch back](tests/restored.png). Watch the sides above the path. Both versions have the same sunset in the open meadow.

Run `make run` here or open `34-plants.nex` on your Next. [Example 33](../33-wood/) has the full list of shortcuts and controls. Hold **T** to hide the tilemap, or **M** to hide the distant scenery. Try **D** for birdsong while the colours change. The mushrooms and roots are scenery. Pip can walk straight past them.

## Six drawings, 36 tiles

Each [drawing](../../shared/undergrowth/pack.c) is 24 pixels wide and 16 high. The build splits it into two rows of three 8×8 tiles, stored in reading order. A dot in a fern, bramble or clump of leaves lets Layer 2 show through. A dot beside the path keeps the field colour.

The [tilemap setup](../../shared/tilemap/hardware.h) copies the drawings from bank 16 into tile patterns 87–122, just after the lamp and below the temporary scrolling tiles at 128. That frees the same 1,152 bytes for the lane map. The plants use no sprites.

[The final grove](../../shared/meadow/landmarks.h) breaks up into three pines and two singles. [Each patch](../../shared/undergrowth/patches.h) has a starting column and a drawing. Try moving the root at column 271 a few tiles to the right. Leave three consecutive columns clear of other plants on that row and watch out for lamp posts.

## Two borders from one Copper list

The Copper sets the same colour on both sides of the picture. A band that matches a sunset gap on the left can cut across a dark trunk on the right.

At startup [the fade table](../../shared/wood/shade.h) stores the original sunset and two sets of eight steps. One set leads to the old woodland bands. The other leads to a single dark blue. [G selects the set](../../shared/undergrowth/border_choice.h) and the camera position selects the step, so walking back retraces the same colours. Only the colour bytes change. The path, dark soil and bird samples keep their places in the Copper list.

Why finish one step early? On the seventh step the brightest sunset bands still round up by one red level, leaving a purple stripe between two blue areas. By [the fence under the canopy](tests/canopy.png) the default border uses the final blue. The coloured version still goes through all eight steps.

## Tests

- `make unit` [checks the fade](tests/meadow_test.c) in both directions, including a held key and the gaps between colour bytes.
- `make test` also runs [the walk in JNEXT](tests/meadow.jds) at 50 and 60 Hz. The three views at shortcut 4 keep Pip still for a direct comparison.
