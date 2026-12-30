# 24 · AY chime

Tap **C** while the fox is walking. Listen for two bright notes above *Foxglove Lane*. Tap **B** to pause the tune, then press **C** again to hear the chime by itself. **B** brings the tune back.

Run `make run` here or launch `24-chime.nex` from the Next's Browser. The owl blitter needs **core 3.03.03 or later**. All [Example 23 controls](../23-background-music/) still work. Holding **C** plays once. Release it and tap again during the fade to start the sound over.

## Two chips, one timer

The tune already uses all three voices of AY 0. The Next has more than one AY chip, so we can give the chime its own tone generator and volume control on channel A of AY 1.

| Chip | What plays | When you press B |
| --- | --- | --- |
| AY 0 | Lead, pluck and bass from [the music player](../../shared/foxglove.h) | All three voices fall silent and the score pauses |
| AY 1 | The [apple chime](../../shared/apple.h) from [Example 08](../08-ay-sound/) | A ringing note finishes and new presses of C still work |

The [CTC interrupt](../../shared/owl/background.h) already runs every 560,000 master clocks. It now advances both players. The chime uses the same six rows as Example 08. The duration field counts timer ticks here, so its 21 ticks take about 0.42 seconds at 28 MHz on either a 50 or a 60 Hz display.

## Why switch back to AY 0?

The two chips share the same ports. A chip selection at [port $FFFD](https://wiki.specnext.dev/NextPort%3A%24FFFD) determines which AY receives the next register writes. If the main loop selected AY 1 and the music interrupt ran before it finished, a bass note could end up on the effects chip.

[The chime code](../../shared/owl/chime.h) keeps the switch in one place.

1. The main loop sets a one-byte request on a new **C** press. It never needs to select AY 1.
2. The timer plays the music tick on AY 0 unless paused. A pending request starts the chime at its first row.
3. When a row changes, the handler selects AY 1 with `$FE`, [writes the row](../../shared/ay_effect.h) and selects AY 0 again with `$FF`. Between rows the chip keeps sounding without any writes.
4. At the end, the handler sets the chime volume to zero and returns to AY 0. The existing pause key can safely silence the tune.

At startup we enable Turbo Sound in [NextReg $08](https://wiki.specnext.dev/NextReg%3A%2408) and centre AY 1 using [NextReg $09](https://wiki.specnext.dev/NextReg%3A%2409). We do this before the music player saves its settings so pausing the tune preserves the chime's position.

## Check it in JNEXT

Run `make test`. The [debugger script](tests/chime.jds) starts with Turbo Sound disabled and follows chip and register selections during the walk. It checks a held key, a restart, pausing partway through a chime, and playing while the music is paused. At both 50 and 60 Hz it checks that the final chime rings as the owl crosses the sun and then falls silent.

Listen to `build/chime.wav` or open `build/chime.csv` and filter the AY writes by chip. Both files are also in the **test-results** download under `examples/24-ay-chime/build/`.
