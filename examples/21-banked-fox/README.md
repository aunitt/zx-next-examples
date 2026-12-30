# 21 · Banking the fox artwork

Run `make run` here or open `21-banks.nex` on the Next. Walk with **O / P**, turn around and then stand still until the fox blinks. You should see the same animation as in [Example 20](../20-scrolling-owl/). The change happens at startup, before the scene appears.

![Banking the fox increases the room below the initial stack pointer from 794 to 11,240 bytes](memory.svg)

The [scrolling scene](../../shared/owl/scrolling.c) still uses the owl blitter and requires **core 3.03.03 or later**. The Makefile enables the experimental core in JNEXT 1.5.46. The MMU technique itself is independent of the blitter.

## Why the fox?

The [ten original poses](../../shared/grouped_fox_art.h) each have 32 rows of 32 characters plus a string terminator per row. That's **10 × 32 × 33 = 10,560 bytes**. The program reads them once to fill the Next's sprite pattern memory.

After that, walking and blinking just select different patterns. Turning mirrors the group. The CPU can spend the rest of the game using that address space for something else.

## Two pages, one bank

The CPU can see 64 KiB at once. The [memory management unit](https://wiki.specnext.dev/Memory_map) divides that address space into eight 8 KiB slots. A 16 KiB NEX bank occupies two 8 KiB pages. Bank 18 is free between the owl poses in 16–17 and the shadow picture in 20–24.

[fox_bank.c](../../shared/fox_bank.c) puts the drawings at the start of `BANK_18` with `#pragma constseg`. Only that file is compiled with this setting. The NEX loader puts the bytes in physical RAM. To read them, [load_banked_artwork()](../../shared/banked_fox.h) temporarily changes which pages the CPU sees.

| CPU addresses | Slot | Before upload | During upload | After upload |
| --- | --- | --- | --- | --- |
| `$4000–$5FFF` | MMU 2 | Normally page 10 | Page 36 · first 8,192 bytes | Saved page |
| `$6000–$7FFF` | MMU 3 | Normally page 11 | Page 37 · remaining 2,368 bytes | Saved page |
| `$8000–$FFFF` | MMU 4–7 | Code, data and stack | Unchanged | Unchanged |

The eighth pose starts 7,392 bytes into the bank. Its first 800 bytes fit on page 36 and the other 256 are on page 37. Mapping the pages side by side lets the [ordinary sprite loader](../../shared/grouped_fox.h) read straight across `$5FFF` into `$6000`.

Changing a mapping copies no bytes and leaves the tile data intact. Interrupts are disabled during setup, and the loader and stack stay above the slots we change. Once all 40 sprite patterns are uploaded, we restore the two saved page numbers. The pointer at `$4000` no longer points at the fox.

## Where did the space go?

These figures come from the linker maps with z88dk build 28293. Both examples use the [same compiler options](../../shared/owl/scrolling.mk). The sizes may change with the compiler.

| Measurement | 20 · Resident | 21 · Banked |
| --- | ---: | ---: |
| Start of program | `$8000` | `$8000` |
| First byte after static data | `$FC3E` | `$D370` |
| Initial stack pointer | `$FF58` | `$FF58` |
| Resident code, constants and data | 31,806 bytes | 21,360 bytes |
| Gap below initial stack pointer | 794 bytes | 11,240 bytes |
| NEX file | 66,048 bytes | 82,432 bytes |

The extra loader costs 114 resident bytes, leaving **10,446 bytes more room**. The stack grows down into this gap, so leave space for function calls and any future interrupts.

The file grows by a whole 16 KiB bank because both upper banks are still in use. Bank 18 has 5,824 bytes left after the drawings.

## Try the checks

Run `make bank` to see the gap reported by JNEXT. The [debugger script](tests/bank.jds) reverses the two starting pages, checks pages 36 and 37 during upload and checks that the original mappings return. This run stops before the scene uses the tiles. A [native C check](tests/check_patterns.c) compares all 10,240 uploaded pixels with the original drawings. The 320 string terminators stay in RAM.

Run `make test` for a normal walk as well. It reuses the [Example 20 script and reference pictures](../20-scrolling-owl/tests/). Only the older-core message has a new reference because it names Example 21.
