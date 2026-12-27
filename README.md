# ZX Spectrum Next examples

[![Build and test in JNEXT](https://github.com/aunitt/zx-next-examples/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/aunitt/zx-next-examples/actions/workflows/ci.yml)

Small, self-contained experiments in C for the ZX Spectrum Next. Each example includes source code, a hardware walkthrough and tests that run in [JNEXT](https://github.com/jorgegv/jnext).

## [01 · Bouncing ball](examples/01-bouncing-ball/)

[![A blue ball bouncing around the full 320 by 256 sprite area in JNEXT](examples/01-bouncing-ball/preview.gif)](examples/01-bouncing-ball/)

Upload a 16×16 sprite once, then move it by writing four bytes per frame. [Read the walkthrough](examples/01-bouncing-ball/) or [jump to the C code](examples/01-bouncing-ball/ball.c).

## Try it without a compiler

1. Open the [builds on main](https://github.com/aunitt/zx-next-examples/actions/workflows/ci.yml?query=branch%3Amain) and choose a successful run.
2. Download the **bouncing-ball** artifact while signed in to GitHub. Unzip it to get `ball.nex`.
3. In JNEXT, choose **Open** and select the file. From a terminal, use `jnext --no-sdcard --load ball.nex`. The demo loops until you reset the machine or close the emulator.

## Build and run

Use GNU Make and [z88dk with zsdcc](https://github.com/z88dk/z88dk/wiki/installation). Put z88dk’s `bin` and GNU `m4` on your PATH and set `ZCCCFG` to its `lib/config`. For the emulator tests, install [JNEXT 1.5.46](https://github.com/jorgegv/jnext/releases/tag/v1.5.46) and [ImageMagick](https://imagemagick.org/) with the `compare` command.

Run these commands from the repository root or the example directory.

| Command | Result |
| --- | --- |
| `make` | Build the example’s `build/ball.nex` and linker map |
| `make run` | Build and launch a standalone JNEXT session |
| `make test` | Rebuild, check motion and compare four rendered frames |
| `make clean` | Remove local build output |

If JNEXT is outside your PATH, pass its executable path to Make. On macOS, for example, run `make run JNEXT=/Applications/jnext.app/Contents/MacOS/jnext`.

The [workflow](.github/workflows/ci.yml) pins the compiler and emulator. Each run saves available logs and PNGs in **test-results**. A passing run also publishes the tested program. Same-repository pull requests include a screenshot preview under **Artifacts**.

Looking for a minimal project with keyboard input? See [Hello World for the Next](https://github.com/aunitt/zx-next-hello-world).

## Licence

[MIT](LICENSE) for the examples and artwork. The compiled programs use the [z88dk runtime](https://github.com/z88dk/z88dk/blob/master/LICENSE).
