# 06 · A longer loop

![The fox walks past a cabin on a 400-pixel loop. The sun disappears for a moment before returning.](preview.gif)

Hold **P** to walk right. A cabin appears among the trees and the sun disappears completely before coming back into view. Hold **O** to retrace your steps. The cursor keys and a Kempston joystick on socket 1 work too.

[Program](loop.c) · [Extra scenery](../../shared/landscape.h) · [Original sunset](../../shared/scenery.h) · [JNEXT tests](tests/loop.jds)

Run `make run` here or `make run EXAMPLE=06-longer-loop` from the [repository root](../../README.md#build-and-run). On the Next, open `06-loop.nex` in the Browser.

## Where do the extra 80 pixels go?

In [Example 05](../05-horizontal-scrolling/) the whole world fitted on the screen. Here the same 320×256 Layer 2 bitmap shows part of a 400×256 world. The other 80 columns wait in RAM. All the scenery moves together, one pixel per refresh. At 50 Hz a lap takes eight seconds.

Each letter below stands for 80 columns. E contains the cabin. Read each row from the current left edge.

```text
Steps       On screen       In RAM
    0     [ A  B  C  D ]      E
   80     [ B  C  D  E ]      A
  160     [ C  D  E  A ]      B
  240     [ D  E  A  B ]      C
  320     [ E  A  B  C ]      D
  400     [ A  B  C  D ]      E
```

## Follow a single step

At the start the display shows world columns 0–319. The hidden strip holds 320–399.

1. **Exchange the first columns.** Save column 0, copy column 320 into its place, then put the saved column in the strip.
2. **Advance both starting positions.** The Layer 2 offset advances to 1. The hardware displays columns 1–319 followed by the newly copied column 320. The strip now starts at 321 and ends with 0.
3. **Reverse the operations to walk left.** Move both positions back first, then exchange those columns. That restores the exact pixels that left the screen, including individual stars and blades of grass.

The two positions wrap independently. `scroll_x` wraps at 320 and controls NextRegs $16 and $71. `strip_x` wraps at 80 and only indexes RAM. After 320 steps both are zero again, but the bitmap now starts with the cabin. After 400 steps the original picture is back with a hardware offset of 80.

## The memory layout

One 256-pixel column occupies 256 consecutive bytes in this Layer 2 mode. An 8 KiB page holds 32 columns. The program generates the picture and the extra strip once at startup.

| Storage | 8 KiB pages | Bytes used |
| --- | --- | ---: |
| 320 visible columns | 18–27 | 81,920 |
| 80 hidden columns | 28–30, first half of page 30 | 20,480 |
| Temporary column | `saved` in the program | 256 |

After the raster reaches line 224, `swap_columns()` maps the relevant pages into two CPU address ranges. MMU2 starts at $4000 and MMU3 starts at $6000. Three 256-byte copies swap the columns. The function restores both page mappings before returning. The fox and key indicators remain hardware sprites.

## What the tests check

Run `make test`. JNEXT walks a lap each way, cancels opposite inputs and retraces a 37-step detour. The forward lap, reverse lap and detour must all match the **same starting screenshot**. Another capture checks the different view after exactly 320 steps. The preview was recorded in JNEXT at 50 Hz. Physical testing is pending.
