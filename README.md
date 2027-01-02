# ZX Spectrum Next examples

[![Build and test in JNEXT](https://github.com/aunitt/zx-next-examples/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/aunitt/zx-next-examples/actions/workflows/ci.yml)

Small, playable experiments in C for the ZX Spectrum Next. Each example includes source code, a hardware walkthrough and tests that run in [JNEXT](https://github.com/jorgegv/jnext).

## [01 · Bouncing ball](examples/01-bouncing-ball/)

[![A blue ball bouncing around the full 320 by 256 sprite area in JNEXT](examples/01-bouncing-ball/preview.gif)](examples/01-bouncing-ball/)

Upload a 16×16 sprite once, then move it by writing four bytes per frame. [Read the walkthrough](examples/01-bouncing-ball/) or [jump to the C code](examples/01-bouncing-ball/ball.c).

## [02 · Walking character](examples/02-walking-character/)

[![A fox walks across a mountain path at sunset and turns around](examples/02-walking-character/preview.gif)](examples/02-walking-character/)

Animate one sprite with eight walking poses, a front-facing turn and hardware mirroring. [Read the walkthrough](examples/02-walking-character/) or [jump to the C code](examples/02-walking-character/walk.c).

## [03 · Player movement](examples/03-player-movement/)

[![The fox responds to O, P and a simulated joystick. Key indicators light up as it walks.](examples/03-player-movement/preview.gif)](examples/03-player-movement/)

Use **O** and **P**, the cursor keys or a Kempston joystick. Release to stop immediately. [Read the walkthrough](examples/03-player-movement/) or [jump to the C code](examples/03-player-movement/player.c).

## [04 · Grouped fox](examples/04-grouped-fox/)

[![A more detailed fox walks and blinks using four linked sprites.](examples/04-grouped-fox/preview.gif)](examples/04-grouped-fox/)

Keep the 32×32 footprint and draw four times as many pixels. Move, animate and mirror four unscaled sprites by updating just the anchor. [Read the walkthrough](examples/04-grouped-fox/) or [jump to the C code](examples/04-grouped-fox/group.c).

## [05 · Horizontal scrolling](examples/05-horizontal-scrolling/)

[![The fox walks in the centre as the whole sunset scrolls past and wraps around.](examples/05-horizontal-scrolling/preview.gif)](examples/05-horizontal-scrolling/)

Scroll a single 320×256 Layer 2 picture with two register writes per step. [Read the walkthrough](examples/05-horizontal-scrolling/) or [jump to the C code](examples/05-horizontal-scrolling/scroll.c).

## [06 · A longer loop](examples/06-longer-loop/)

[![A little cabin comes into view as the fox walks around a 400-pixel landscape.](examples/06-longer-loop/preview.gif)](examples/06-longer-loop/)

Extend the sunset by 80 pixels. Swap one column at a time to scroll a 400-pixel world through the same 320-pixel display. [Read the walkthrough](examples/06-longer-loop/) or [jump to the C code](examples/06-longer-loop/loop.c).

## [07 · Timing memcpy and DMA](examples/07-dma-timing/)

[![The fox walks past the cabin while two counters show the last CPU and DMA timings.](examples/07-dma-timing/preview.gif)](examples/07-dma-timing/)

Hold **P** to walk, then tap **D** for DMA or **M** for `memcpy`. The two numbers show the last column swap in CTC ticks. Lower is faster. [Read the walkthrough](examples/07-dma-timing/) or [jump to the C code](examples/07-dma-timing/timing.c).

## [08 · AY sound effects](examples/08-ay-sound/)

[![Text soundboard showing the jump effect and its tone period, noise period and volume](examples/08-ay-sound/tests/jump.png)](examples/08-ay-sound/)

Press **1–5** to play five effects on a single AY channel. **Space** stops the sound. Watch the pitch and volume change as the effect plays. [Read the walkthrough](examples/08-ay-sound/) or [explore the sound tables](examples/08-ay-sound/effects.h).

## [09 · Stereo footsteps](examples/09-stereo/)

[![The footsteps are playing on the left speaker](examples/09-stereo/tests/left.png)](examples/09-stereo/)

Press **1**, **2** or **3** to hear the same footsteps on the left, in the centre or on the right. Press **4** to walk across the stereo field. [Read the walkthrough](examples/09-stereo/) or [see how the test checks the recorded sound](examples/09-stereo/tests/check_stereo.c).

## [10 · An AY tune](examples/10-ay-tune/)

[![Foxglove Lane playing on three AY voices with the current column highlighted](examples/10-ay-tune/tests/playing.png)](examples/10-ay-tune/)

Listen to **Foxglove Lane**, an original eight-bar loop. Follow the highlighted notes and press **1–3** to switch each part on or off. [Read the walkthrough](examples/10-ay-tune/) or [explore the score](shared/foxglove_score.h).

## [11 · DAC birdsong](examples/11-dac-birdsong/)

[![A bird flies past three perches as the right bird answers](examples/11-dac-birdsong/tests/reply.png)](examples/11-dac-birdsong/)

Press **A** to hear two birds answer each other, then **Space** to send a bird across the sky. Timed DMA feeds the DACs while the CPU animates the sprites. [Read the walkthrough](examples/11-dac-birdsong/) or [see the DMA setup](examples/11-dac-birdsong/dac.h).

## [12 · Line interrupts](examples/12-line-interrupt/)

[![Foxglove Lane with counters for elapsed and missed frames](examples/12-line-interrupt/tests/playing.png)](examples/12-line-interrupt/)

Wake the CPU once per frame with a line interrupt. Pause the tune and watch the clock keep counting, then press **S** to skip three updates. Press **C** to clear the counters. [Read the walkthrough](examples/12-line-interrupt/) or [see the interrupt handler](shared/line_interrupt.h).

## [13 · CTC music clock](examples/13-ctc-music/)

[![Foxglove Lane with separate counts for video frames, music ticks and missed updates](examples/13-ctc-music/tests/skipped.png)](examples/13-ctc-music/)

Press **S** again. The screen skips three updates, but the music keeps playing in time. A pair of CTC channels now drives the tune independently of the display. [Read the walkthrough](examples/13-ctc-music/) or [see the music interrupt](examples/13-ctc-music/music.c).

## [14 · Follow the fox](examples/14-camera/)

[![The fox walks past a signpost and returns as the camera follows](examples/14-camera/preview.gif)](examples/14-camera/)

Watch **FOX** and **CAM** as you change direction. The fox can walk across the middle of the screen before the camera starts following. [Read the walkthrough](examples/14-camera/), [explore the movement rules](shared/world.h) or [try the native tests](examples/14-camera/tests/world_test.c).

## [15 · A tiled foreground](examples/15-tilemap/)

[![The fox stops by the cabin. The tiled foreground disappears and returns.](examples/15-tilemap/preview.gif)](examples/15-tilemap/)

Hold **T** to hide the foreground. Watch the same camera scroll a hardware tilemap over a Layer 2 sunset. [Read the walkthrough](examples/15-tilemap/) or [explore the tiles](shared/tilemap/tiles.h).

## [16 · Parallax scrolling](examples/16-parallax/)

[![The fox runs past the cabin as the mountains drift more slowly behind the pines](examples/16-parallax/preview.gif)](examples/16-parallax/)

Watch the trees pass the mountains. Hold **Space** to move both layers together, then release it to bring back the depth. [Read the walkthrough](examples/16-parallax/) or [see how half-pixels work](shared/tilemap/parallax.h).

## [17 · Copper sunset](examples/17-copper/)

[![The original sky, Copper colours and dithered sunset shown in turn](examples/17-copper/preview.gif)](examples/17-copper/)

Hold **C** for the original sky or **D** for the Copper gradient. Release both to blend the colours with a repeating pattern of dots. [Read the walkthrough](examples/17-copper/) or [see the Copper instructions](examples/17-copper/copper.c).

## [18 · Fixed sun and stars](examples/18-fixed-sky/)

[![Mountains pass in front of the fixed sun as the fox walks](examples/18-fixed-sky/preview.gif)](examples/18-fixed-sky/)

Watch a ridge pass across the sun. Hold **M** to hide the mountains or **T** to hide the forest. The Copper switches one tilemap from a fixed sky to scrolling land. [Read the walkthrough](examples/18-fixed-sky/) or [see how the split works](shared/sunset/fixed_sky.h).

## [19 · Owl at sunset](examples/19-owl/)

[![An owl glides across the striped sun](examples/19-owl/preview.gif)](examples/19-owl/)

Watch a 96×48 owl cross the sky using the **core 3.03.03 blitter**. Hold **Space** to pause its flight while you walk the fox. [Read the walkthrough](examples/19-owl/) or [see the two rectangle copies](shared/owl/blitter.h).

## [20 · Scrolling owl](examples/20-scrolling-owl/)

[![The fox leads the camera across the trail while the owl flies past the peaks](examples/20-scrolling-owl/preview.gif)](examples/20-scrolling-owl/)

Hold **Space** to freeze the owl over the sun, then walk with **O / P**. The mountains move through the gaps between its feathers. Uses the **core 3.03.03 blitter**. [Read the walkthrough](examples/20-scrolling-owl/) or [see how to split a pose at the bitmap edge](shared/owl/wrap.h).

## [21 · Banking the fox artwork](examples/21-banked-fox/)

[![Banking the fox frees 10,446 bytes in the resident program](examples/21-banked-fox/memory.svg)](examples/21-banked-fox/)

The fox walks, turns and blinks exactly as in Example 20. At startup two 8 KiB pages bring all ten poses into view just long enough to upload the sprite patterns. [Compare the memory maps](examples/21-banked-fox/) or [see the page switch](shared/banked_fox.h).

## [22 · Sunset border](examples/22-sunset-border/)

[![The sky and path extend into the outer border as the fox walks](examples/22-sunset-border/preview.gif)](examples/22-sunset-border/)

Follow the path right out to the edge of the display. The Copper changes the sky's fallback colour, then switches to the ULA palette to match the path and dark soil. [Compare the two borders](examples/22-sunset-border/) or [see how the bands line up](shared/sunset/border.h).

## [23 · Background music](examples/23-background-music/)

Walk through the sunset to *Foxglove Lane*. Hold **Space** to freeze the owl, or tap **B** to pause just the tune. [See how the two clocks work together](examples/23-background-music/) and [test what happens when an interrupt spans a scanline](examples/23-background-music/tests/raster_test.c).

## [24 · AY chime](examples/24-ay-chime/)

Tap **C** to play the apple chime over *Foxglove Lane*. Press **B** to pause the tune and try the chime on its own. [See how two AY chips share one timer](examples/24-ay-chime/) or [follow the chip selections](shared/owl/chime.h).

## [25 · Sampled birdsong](examples/25-birdsong/)

Tap **D** to hear the bird from Example 11 over the tune and chime. [See how the Copper plays a sample while the blitter draws the owl](examples/25-birdsong/) and [how bank 19 holds the recording](shared/sunset/sample.asm).

## [26 · Collect the apple](examples/26-apple/)

Walk right past the signpost to find a red apple. Collect it for a puff of sparks and a chime, then turn around. [Compare the sprite collision flag with the pickup decision](examples/26-apple/) or [read the rules in C](shared/pickup/rules.h).

## [27 · Stereo footsteps](examples/27-footsteps/)

Listen with headphones as the fox turns around. A soft scuff follows each paw across the screen. Tap **B** to hear the steps without the tune. [See how the fox’s position sets the balance](shared/walk/contact.h) or [follow the AY player](shared/walk/paws.h).

## [28 · Acceleration and braking](examples/28-acceleration/)

Try stopping beside the signpost, then tap **V** and try again. Compare the gradual start and stop in **RAMP** with the instant response in **SNAP**. [Watch the velocity meter during a turn](examples/28-acceleration/) or [see how to move by fractions of a pixel in C](shared/walk/motion.h).

## [29 · Jumping and gravity](examples/29-jump/)

Walk underneath the apple by the cottage, then press **Space** or **joystick fire** to jump and collect it. [See how gravity brings Pip back down](shared/jump/jump.h) or [inspect the two new poses](shared/jump/jump_art.h).

## [30 · Pip in four bits](examples/30-four-bit/)

Can you spot the difference from 29? Pip still has all twelve poses. [Pack two pixels into each byte](shared/jump/packed.h) to free 6 KiB of sprite pattern memory without changing a single colour.

## [31 · Meadow apples](examples/31-meadow/)

Walk over a red apple, jump over a green one, then turn back for it. [See how Pip remembers each pickup](shared/meadow/meadow.h) and how [one drawing gives us two colours](shared/meadow/meadow.c).

## [32 · A longer lane](examples/32-lane/)

Start at the cottage and follow the path for ten screens. Walk back and find the same flowers, fences and lamps. [See where they go](shared/meadow/landmarks.h) or [follow the camera to the end of the lane](shared/meadow/lane.h).

## [33 · Into the wood](examples/33-wood/)

Press **2** and walk right as bushes give way to taller trees. Press **3** to try the transition in either direction. [Follow the route](shared/wood/route.h) or [see how the woodland is drawn](shared/wood/paint.c).

## [34 · Woodland undergrowth](examples/34-undergrowth/)

Press **3** to find the last few pines and the first ferns. Press **4** and tap **G** to compare two borders under the canopy. [See the tile drawings](shared/undergrowth/pack.c) or [move a patch](shared/undergrowth/patches.h).

## [35 · The first apple tree](examples/35-apple-tree/)

Press **4**, walk left under the red apple and jump with **Space** or **fire**. [See how the tree is drawn](examples/35-apple-tree/tree.inc) and [how Pip reaches the fruit](shared/meadow/meadow.h).

## [36 · A taller apple tree](examples/36-canopy/)

Press **4** to see a single crown above the forked trunk. Hold **O** to walk back towards the meadow. [See how the sky gives way to scrolling leaves](shared/canopy/canopy.h).

## [37 · A fallen log](examples/37-log/)

Press **4**, then hold **P** until Pip stops at the log. Keep holding right and tap **Space**. [See how Pip clears the wood from a standing start](shared/log/log.h).

## [38 · Banking the smaller sprites](examples/38-artwork/)

The log, apple and keycaps look the same. [See where the drawings moved](examples/38-artwork/memory.svg) and how much room that left for the stack.

## [39 · A wren in the meadow](examples/39-bird/)

Press **2** and walk left with **O**. Listen for a greeting on the left, a song overhead and a last chirp on the right. [See how the two speakers follow Pip](examples/39-bird/perch.h).

## [40 · Sunset on the river](examples/40-river/)

Watch the sunset ripple between two still banks. Tap **R** for still water, **B** to compare broad and fine waves, or hold **T** to [reveal the reflection beneath the banks](examples/40-river/tests/open.png).

## [41 · Down to the riverbank](examples/41-riverbank/)

Tap **5** and hold **P** to follow Pip out of the wood. The [sun and its reflection](examples/41-riverbank/tests/bank.png) come into view together. Walk back with **O**.

## [42 · A wider river](examples/42-wide-river/)

Tap **5** and walk right with **P**. Watch the ripples reach both banks of [a river twice as wide](examples/42-wide-river/tests/bank.png) as in Example 41.

## [43 · Mr Badger and his punt](examples/43-badger/)

Tap **5** and hold **P** to meet [Mr Badger](examples/43-badger/tests/bank.png). Watch his eye as the boat bobs. Nine linked sprites move together and just one changes when he blinks.

## [44 · The apple fare](examples/44-fare/)

Tap **5** and hold **P** to see what [Mr Badger asks for](examples/44-fare/tests/price.png). See how his answer changes when you come back with all four apples.

## Try it without a compiler

1. Open the [builds on main](https://github.com/aunitt/zx-next-examples/actions/workflows/ci.yml?query=branch%3Amain) and choose a successful run.
2. While signed in to GitHub, download **zx-next-examples** and unzip it. The archive contains all the numbered programs in one folder.
3. Open any `.nex` file in JNEXT or copy the programs to your Next’s SD card and launch one from the Browser. From a terminal, try `jnext --no-sdcard --load 03-player.nex`. For 19–30 enable the blitter with `--experimental-core-30303`, as in `jnext --no-sdcard --experimental-core-30303 --load 20-flight.nex`. Add `--full-border` for Examples 22–44 to see the surround.

| Example directory | Program |
| --- | --- |
| `01-bouncing-ball` | `01-ball.nex` |
| `02-walking-character` | `02-walk.nex` |
| `03-player-movement` | `03-player.nex` |
| `04-grouped-fox` | `04-group.nex` |
| `05-horizontal-scrolling` | `05-scroll.nex` |
| `06-longer-loop` | `06-loop.nex` |
| `07-dma-timing` | `07-timing.nex` |
| `08-ay-sound` | `08-sound.nex` |
| `09-stereo` | `09-stereo.nex` |
| `10-ay-tune` | `10-tune.nex` |
| `11-dac-birdsong` | `11-birds.nex` |
| `12-line-interrupt` | `12-interrupt.nex` |
| `13-ctc-music` | `13-ctc.nex` |
| `14-camera` | `14-camera.nex` |
| `15-tilemap` | `15-tilemap.nex` |
| `16-parallax` | `16-parallax.nex` |
| `17-copper` | `17-copper.nex` |
| `18-fixed-sky` | `18-sky.nex` |
| `19-owl` | `19-owl.nex` |
| `20-scrolling-owl` | `20-flight.nex` |
| `21-banked-fox` | `21-banks.nex` |
| `22-sunset-border` | `22-edge.nex` |
| `23-background-music` | `23-music.nex` |
| `24-ay-chime` | `24-chime.nex` |
| `25-birdsong` | `25-bird.nex` |
| `26-apple` | `26-apple.nex` |
| `27-footsteps` | `27-steps.nex` |
| `28-acceleration` | `28-move.nex` |
| `29-jump` | `29-jump.nex` |
| `30-four-bit` | `30-pip.nex` |
| `31-meadow` | `31-meadow.nex` |
| `32-lane` | `32-lane.nex` |
| `33-wood` | `33-wood.nex` |
| `34-undergrowth` | `34-plants.nex` |
| `35-apple-tree` | `35-tree.nex` |
| `36-canopy` | `36-canopy.nex` |
| `37-log` | `37-log.nex` |
| `38-artwork` | `38-art.nex` |
| `39-bird` | `39-bird.nex` |
| `40-river` | `40-river.nex` |
| `41-riverbank` | `41-bank.nex` |
| `42-wide-river` | `42-wide.nex` |
| `43-badger` | `43-badger.nex` |
| `44-fare` | `44-fare.nex` |

## Build and run

Use GNU Make and [z88dk with zsdcc](https://github.com/z88dk/z88dk/wiki/installation). Put z88dk’s `bin` and GNU `m4` on your PATH and set `ZCCCFG` to its `lib/config`. For the emulator tests, install [JNEXT 1.5.46](https://github.com/jorgegv/jnext/releases/tag/v1.5.46) and [ImageMagick](https://imagemagick.org/) with the `compare` command. The audio checks in 09, 11, 25, 27 and 39, the unit tests in 14–16 and 31–32, the artwork packer and tests in 19–30, and the artwork and tests in 33–44 also need a native C99 compiler (`cc` or set `HOSTCC`).

Keep [shared/](shared/) alongside `examples/` when building from source. The [shared compiler settings](shared/compiler.mk) make ZSDCC warnings fail the build locally and in CI.

Each example builds independently within the checkout and writes a numbered `.nex` file to its own `build/` directory. The programs include all their artwork and sound data, so you can copy just the `.nex` files into one folder on the Next and sort by name.

From the repository root, use the commands below. Inside any example directory, `make`, `make run`, `make test` and `make clean` apply to that example alone.

| Command | Result |
| --- | --- |
| `make` | Build all programs and their linker maps |
| `make run` | Launch the bouncing ball in JNEXT |
| `make run EXAMPLE=02-walking-character` | Launch the walking fox in JNEXT |
| `make run EXAMPLE=03-player-movement` | Control the fox in JNEXT |
| `make run EXAMPLE=04-grouped-fox` | Control the four-sprite fox |
| `make run EXAMPLE=05-horizontal-scrolling` | Scroll the sunset under the fox |
| `make run EXAMPLE=06-longer-loop` | Walk past the cabin on a longer loop |
| `make run EXAMPLE=07-dma-timing` | Compare CPU and DMA timing on screen and in the debugger log |
| `make run EXAMPLE=08-ay-sound` | Play five AY effects from the keyboard |
| `make run EXAMPLE=09-stereo` | Listen to footsteps moving from left to right |
| `make run EXAMPLE=10-ay-tune` | Play Foxglove Lane and mute individual voices |
| `make run EXAMPLE=11-dac-birdsong` | Play sampled bird calls through the DACs |
| `make run EXAMPLE=12-line-interrupt` | Play Foxglove Lane with a line interrupt and frame counters |
| `make run EXAMPLE=13-ctc-music` | Keep the music playing through missed display updates |
| `make run EXAMPLE=14-camera` | Walk through a looping world with a following camera |
| `make -C examples/14-camera unit` | Test the camera rules with just Make and a native C compiler |
| `make run EXAMPLE=15-tilemap` | Walk through the tiled forest and hold T to reveal the backdrop |
| `make -C examples/15-tilemap unit` | Check every column of the scrolling tilemap with a native C compiler |
| `make run EXAMPLE=16-parallax` | Compare half-speed mountains with matched scrolling |
| `make -C examples/16-parallax unit` | Test fractional movement, changes of speed and wrapping |
| `make run EXAMPLE=17-copper` | Compare the original, stepped and dithered skies |
| `make run EXAMPLE=18-fixed-sky` | Walk under a fixed sky with scrolling mountains and trees |
| `make run EXAMPLE=19-owl` | Fly an owl across the sun with the blitter |
| `make run EXAMPLE=20-scrolling-owl` | Walk under the owl with parallax scrolling |
| `make -C examples/20-scrolling-owl unit` | Check every flight step at every Layer 2 offset |
| `make run EXAMPLE=21-banked-fox` | Run the scrolling scene with fox drawings in bank 18 |
| `make -C examples/21-banked-fox bank` | Check the memory gap, page restoration and all 40 sprite patterns |
| `make run EXAMPLE=22-sunset-border` | Show the Copper bands in the full border |
| `make run EXAMPLE=23-background-music` | Play Foxglove Lane while walking and scrolling |
| `make -C examples/23-background-music unit` | Simulate a music interrupt across each raster wait |
| `make run EXAMPLE=24-ay-chime` | Play the chime on a second AY chip while the music continues |
| `make run EXAMPLE=25-birdsong` | Play the recorded chirp over the two AY chips |
| `make run EXAMPLE=26-apple` | Collect the apple and watch the collision indicator |
| `make run EXAMPLE=27-footsteps` | Hear the footsteps follow the fox across the screen |
| `make run EXAMPLE=28-acceleration` | Compare gradual and instant movement with V |
| `make run EXAMPLE=29-jump` | Jump for the apple with Space or joystick fire |
| `make run EXAMPLE=30-four-bit` | Play the same jump with 4-bit sprites for Pip |
| `make run EXAMPLE=31-meadow` | Collect four apples in the meadow |
| `make run EXAMPLE=32-lane` | Follow the lane to its far end and back |
| `make run EXAMPLE=33-wood` | Walk from the meadow into the wood |
| `make run EXAMPLE=34-undergrowth` | Compare the woodland borders with G |
| `make run EXAMPLE=35-apple-tree` | Jump to pick the apple from a low branch |
| `make run EXAMPLE=36-canopy` | Switch from fixed sky to scrolling treetops |
| `make run EXAMPLE=37-log` | Jump over a fallen log |
| `make run EXAMPLE=38-artwork` | Load eight more drawings from Pip’s bank |
| `make run EXAMPLE=39-bird` | Hear the wren from Pip’s point of view |
| `make run EXAMPLE=40-river` | Ripple the sunset with the Copper |
| `make run EXAMPLE=41-riverbank` | Follow Pip to the water’s edge |
| `make run EXAMPLE=42-wide-river` | Widen the crossing and ripple the whole river |
| `make run EXAMPLE=43-badger` | Meet Mr Badger in his bobbing punt |
| `make run EXAMPLE=44-fare` | Ask Mr Badger about the fare |
| `make test` | Rebuild all examples, check motion, input, AY writes, stereo audio, DAC transfers and interrupt timing, and compare rendered frames |
| `make clean` | Remove local build output |

If JNEXT is outside your PATH, pass its executable path to Make. On macOS, for example, run `make run EXAMPLE=02-walking-character JNEXT=/Applications/jnext.app/Contents/MacOS/jnext`.

### Run the CI build with Docker

The [workflow](.github/workflows/ci.yml) pins the [zx-next-ci](https://github.com/aunitt/zx-next-ci) image by digest. It includes z88dk, JNEXT and ImageMagick for Linux AMD64 and ARM64. With Docker running, you can build and test from the repository root without installing those tools locally.

```sh
docker run --rm --network none --user "$(id -u):$(id -g)" -e HOME=/tmp \
  -v "$PWD:/src" ghcr.io/aunitt/zx-next-ci:0.1.3 make test collect
```

GitHub Actions runs thirteen groups in parallel using the same image. To repeat one group locally, use the matching command.

| Examples | Command |
| --- | --- |
| 01–13 | `make test TEST_GROUP=basics` |
| 14–20 | `make test TEST_GROUP=scenery` |
| 21–23 | `make test TEST_GROUP=integration` |
| 24–25 | `make test TEST_GROUP=effects` |
| 26–28 | `make test TEST_GROUP=game` |
| 29–31 | `make test TEST_GROUP=movement` |
| 32 | `make test TEST_GROUP=lane` |
| 33 | `make test TEST_GROUP=woodland` |
| 34 | `make test TEST_GROUP=undergrowth` |
| 35–36 | `make test TEST_GROUP=trees` |
| 37–40 | `make test TEST_GROUP=obstacles` |
| 41–43 | `make test TEST_GROUP=river` |
| 44 onwards | `make test TEST_GROUP=ferry` |

Plain `make test` still runs everything. Append new examples to the [root list](Makefile) and the last group picks them up automatically.

The `jnext-group-*` artifacts carry the tested files to a single collection job. **test-results** contains the available screenshots, audio, CSV files and separate setup and test logs for each group, even if a test fails. Same-repository pull requests include screenshot galleries under **Artifacts**, with ten examples per gallery for 01–20 and up to five per gallery from 21 onwards.

After all groups pass, `make collect` checks the full list without rebuilding anything. Download **zx-next-examples** for the single ZIP of all programs. The workflow publishes it only if every expected `.nex` file is present, non-empty and uniquely named.

Looking for a minimal project with keyboard input? See [Hello World for the Next](https://github.com/aunitt/zx-next-hello-world).

## Licence

[MIT](LICENSE) for the examples and artwork. The compiled programs use the [z88dk runtime and Clairsys font](https://github.com/z88dk/z88dk/blob/master/LICENSE).
