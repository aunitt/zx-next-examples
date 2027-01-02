# 44 · The apple fare

Launch `44-fare.nex` on a 2 MiB Next or run `make run` here. Tap **5** and hold **P** until Pip reaches the bank. Mr Badger greets him as soon as his paws are on the ground. Watch his mouth, then wait a few seconds for his answer.

![Mr Badger asking for four apples](tests/price.png)

## Try both replies

The quick walk from **5** takes Pip past just one apple. The shortcuts keep the basket, so you can go straight back for the other three.

| Stop | What to do | Basket |
| --- | --- | --- |
| **5** · clearing | Walk right to the water and wait for the hint. | 1/4 |
| **1** · home | Walk right over the first apple. | 2/4 |
| **2** · meadow | Walk right over the next apple. | 3/4 |
| **4** · wood | Walk left until Pip is under the apple. Jump with **Space** or fire. | 4/4 |
| **5** · clearing | Walk right again. The first apple you picked is still gone. | 4/4 |

| A few apples short | Enough for the fare |
| --- | --- |
| ![Have another look along the lane](tests/hint.png) | ![All aboard](tests/welcome.png) |

Walk away with **O** to end the conversation. Jumping hides the bubble until Pip lands. **R** at the bank puts the apples back and Mr Badger checks the basket again. This example stops at the invitation. Pip keeps his apples and the punt stays moored. The dialogue is text only.

## Three messages in one picture

The [artwork packer](pack.c) draws a 128 × 32 bubble. A four-bit pixel can choose among 16 palette entries. We use the first half for transparency and the frame. Inside the bubble we start with colour index 8 and give each message one bit.

| Message | Add this bit wherever a letter covers the pixel |
| --- | --- |
| Greeting and price | 1 |
| Hint | 2 |
| Invitation | 4 |

For example, a pixel used by the greeting and invitation has index 13, from 8 + 1 + 4. It should be dark for those two messages and white for the hint. [The display code](speech.h) makes this choice for each of the eight possible combinations. Changing the words takes eight colour writes. All sixteen sprites keep their pictures.

The Copper also uses the palette ports for the sunset. We change the bubble colours just after the line 224 interrupt and select the sky’s tile palette again before the next gradient starts.

## Talking and blinking

[Example 43](../43-badger/) put the eye on the anchor sprite. The mouth sits in the square below it. A second drawing of that square lets Mr Badger talk and blink independently, while the pole and boat continue to bob. The mouth and bubble add 2,176 bytes to bank 17. We map both halves together at startup to read across the 8 KiB boundary.

[The conversation](fare.h) shows the price for 150 grounded frames, about three seconds at 50 Hz. It keeps the answer visible until Pip leaves or the basket changes. The [native tests](tests/fare_test.c) check the fare, timing, jumps, resets and repeat visits. The [JNEXT test](tests/meadow.jds) collects all four apples with keyboard input and checks the audio, water and palette timing at both refresh rates.
