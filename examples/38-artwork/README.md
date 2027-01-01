# 38 · Banking the smaller sprites

Run `make run` here or open `38-art.nex` on the Next. Walk past the sign with **P** and collect the first apple. Watch the puff and the key lighting up. Press **4** to visit the wood, hold **P** until Pip bumps into the log and tap **Space** to jump over it.

Everything should look and sound just as it did in [Example 37](../37-log/). The difference is where the game keeps eight drawings that it reads only at startup.

![Comparison of room below the stack and the new page 37 layout](memory.svg)

## Why move drawings that small?

Each picture is a string of 256 digits followed by a zero byte. The two [keys](../../shared/keys.inc), [sign](../../shared/sign.inc), [apple](../../shared/pickup/apple.inc), three [puffs](../../shared/pickup/puff.inc) and [log](../../shared/log/log.inc) take **8 × 257 = 2,056 bytes**. Once the Next has the pixels in sprite memory, the game only needs the pattern numbers.

[Example 21](../21-banked-fox/) already maps bank 18 to load Pip. The twelve poses now take 12 × 32 × 33 = 12,672 bytes, leaving 3,712 bytes in that bank. We can fit all eight drawings in the space that was already there.

| Local build | 37 | 38 |
| --- | ---: | ---: |
| First address after static data | `$FCF7` | `$F50D` |
| Initial stack pointer | `$FF58` | `$FF58` |
| Gap below the initial stack pointer | 609 bytes | 2,635 bytes |
| Unused space in bank 18 | 3,712 bytes | 1,656 bytes |
| NEX file size | 279,040 bytes | 279,040 bytes |

The other changes cost 30 resident bytes in this build, leaving **2,026 extra bytes**. The stack grows down into that gap during calls and interrupts. Leave room for it. Compiler output can vary, so run `make bank` to see the figures for your build.

## Follow the apple

1. [The compiler](../../shared/fox_bank.c) puts the smaller drawings immediately after Pip. The [Props structure](../../shared/props.h) describes their order. Each example uses the same source pixels.
2. [The loader](../../shared/banked_fox.h) saves the current mappings and puts pages 36 and 37 side by side at `$4000–$7FFF`. Pip starts at `$4000`. Adding 12,672 bytes gives `$7180`, the start of the two keys. The apple follows the keys and sign at `$7483`.
3. [load_props](../../shared/meadow/meadow.c) calls the usual loaders while the bank is visible. [load_pattern](../../shared/sprites.h) turns each digit into a palette index and sends 256 bytes to the sprite port. The zero terminator stays in the bank.
4. The loader restores both mappings before interrupts start. The tilemap is visible to the CPU again. Collecting an apple simply selects each puff pattern in turn, with no extra paging during play.

## Check the upload

`make bank` runs a [JNEXT script](tests/bank.jds) that deliberately swaps the two starting pages. It checks that the loader restores those exact pages, then stops before the game uses them. A [native check](tests/check_patterns.c) compares all 2,048 pixel writes with the drawings.

`make test` also runs [Example 37’s walk](../37-log/tests/meadow.jds) and native collision tests. It compares both refresh rates against the same nine reference pictures.
