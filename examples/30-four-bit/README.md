# 30 · Pip in four bits

Try the jump from [Example 29](../29-jump/) again. Watch Pip’s paws on the way up and down, then stand still for the blink. They should look exactly the same. This time the Next has room for **another twelve poses**.

![Pip in the air, using the same reference picture as Example 29](../29-jump/tests/leap.png)

Run `make run` here or open `30-pip.nex` on a Next with **core 3.03.03 or later** for the owl blitter. Walk with **O/P**, the cursor keys or Kempston. Jump with **Space** or **fire**. After landing, press **R** to bring back the apple. **H** holds the owl still, **B** pauses the music, **C** plays the chime and **D** plays the bird.

## Why does it look the same?

Pip already fits into the first 16 entries of the sprite palette. Zero is transparent. The [drawings](../../shared/grouped_fox_art.h) and [jump poses](../../shared/jump/jump_art.h) use digits and letters for the other 15 entries.

Look for `3F` in a row of fur. Example 29 sends two bytes, `0x03` and `0x0F`. The [new loader](../../shared/jump/packed.h) sends one byte, `0x3F`. The Next reads the high four bits for the left pixel and the low four for the right. Both pixels still use their original colours.

## How do the four squares fit?

Each 16×16 square takes 128 bytes. Two squares now share one 256-byte block of [sprite pattern memory](https://wiki.specnext.dev/Sprites#Sprite_Patterns).

| Square | Block relative to the pose | Half |
| --- | --- | --- |
| Top left (anchor) | 0 | First |
| Top right | 0 | Second |
| Bottom left | 1 | First |
| Bottom right | 1 | Second |

The Next calls the half selector **N6**. It’s the low bit of the picture number. For an upload it goes in bit 7 of port `$303B`. For a relative sprite it goes in bit 5 of attribute 4. The [anchor](../../shared/grouped_fox.h) always starts in the first half of an even-numbered block. It selects 4-bit mode for the whole group. Changing the pose advances two blocks at a time. Turning still mirrors all four squares together.

## Where did the space go?

| Sprite pattern memory | 29 | 30 |
| --- | ---: | ---: |
| Pip, 12 poses × 4 squares | 12 KiB | 6 KiB |
| All other artwork, still 8-bit | 4 KiB | 4 KiB |
| **Free out of 16 KiB** | **0** | **6 KiB** |

The scene still uses 20 sprite slots, four for Pip. The original text drawings still occupy 12,672 bytes in [bank 18](../../shared/banked_fox.h). We pack them once at startup, so the saving is in the sprite hardware. The program file stays the same size.

## How do we check?

- `make packing` uses [JNEXT](tests/packing.jds) to count 6,144 writes to the sprite pattern port. It separates each byte back into two pixels. [Example 21’s checker](../21-banked-fox/tests/check_patterns.c) compares all 12,288 pixels with the drawings.
- `make test` also runs the native jump tests and [Example 29’s walk](../29-jump/tests/flight.jds) at 50 and 60 Hz. Both examples share the same eight reference pictures. Only the older-core message has a new example number.
