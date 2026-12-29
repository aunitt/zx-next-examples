# 14 · Follow the fox

![The fox walks past a signpost, stops by the cabin and comes back](preview.gif)

Hold **P** and watch the fox walk towards the sign. The first 48 steps leave the landscape still. On the next step the camera starts moving and the fox stays in the same place on screen. Press **O** to turn back. The camera waits while the fox crosses the middle of the picture.

[Movement rules](../../shared/world.h) · [Main loop](camera.c) · [Signpost](../../shared/sign.h) · [Position display](../../shared/readout.h) · [Native tests](tests/world_test.c)

## Try it

Run `make run` here or open `14-camera.nex` on the Next. The cursor keys and a joystick in socket 1 work too. Opposite directions cancel.

The path is the 400-pixel loop from [Example 06](../06-longer-loop/). **FOX** shows the world position of the fox's centre. **CAM** shows which world pixel is at the left edge of the screen. Both count from 000 to 399. The sign always stands at **240**.

| Walking right | FOX | CAM | Fox centre on screen | Sign centre on screen |
| --- | ---: | ---: | ---: | ---: |
| Start | 160 | 000 | 160 | 240 |
| Reach the right limit | 208 | 000 | 208 | 240 |
| Take one more step | 209 | 001 | 208 | 239 |
| Pass the sign | 240 | 032 | 208 | 208 |
| Cross the world boundary | 000 | 192 | 208 | 48 |

On the way back, the fox passes the same sign at **FOX 240**, this time at **CAM 128**. Both are now at screen position 112.

## Three kinds of position

**World.** [`move_fox()`](../../shared/world.h) moves the fox one pixel and wraps at the ends. As long as its centre stays between 112 and 208 on screen, the camera stays still. Beyond either limit, it follows by one pixel. That gives the fox room to turn without the whole landscape changing direction immediately.

**Screen.** Subtract the camera position from the object's position. At the world boundary, `0 - 192` gives −192. Add the loop width of 400 to get 208. The same calculation places the sign. [`screen_x()`](../../shared/world.h) chooses the copy nearest the middle of the screen, so the jump between copies happens in the hidden 80 pixels. The [sign sprite](../../shared/sign.h) can slide partway off either edge. The fox's four sprite slots have priority so it walks in front of the post.

**Layer 2.** The camera covers a 400-pixel world but the bitmap is only 320 pixels wide. The [column exchange from Example 07](../../shared/column_scroll.h) moves one column between the bitmap and the hidden strip using DMA. Only a camera step triggers that exchange. After one full camera lap, **CAM** reads 000 again while the hardware scroll offset is 80. The picture is back where it started.

## Test the rules without a Next

Run the following command from this directory.

```sh
make unit
```

This needs only Make and a C99 compiler. Set `HOSTCC` to choose a different compiler. The [test program](tests/world_test.c) includes the same [world.h](../../shared/world.h) that z88dk compiles for the Next. There are no video registers, input ports or emulator calls in the movement rules.

The tests check a walk and reversal, then try left, idle and right at every combination of 400 camera positions and 97 allowed fox positions. Stepping back must restore the fox's world position. The camera can stay where it is. A separate test follows the sign for a whole lap.

Run `make test` for the native tests and the [JNEXT walk](tests/camera.jds). The emulator checks the compiled program, including keyboard and joystick input, sprite priority, clipping and the separate hardware and strip offsets. After a lap each way, the fox returns to the centre and both views must match the original screenshot pixel for pixel.
