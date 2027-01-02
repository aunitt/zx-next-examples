# 43 · Mr Badger and his punt

Launch `43-badger.nex` on a 2 MiB Next or run `make run` here. Tap **5**, then hold **P** until Pip stops at the river. Watch the brim of Mr Badger’s cap against the bank. The punt rises and falls by a pixel and every so often he blinks.

![Pip meets Mr Badger at the landing](tests/bank.png)

Try **Space** at the water’s edge. Pip still lands on dry ground. Walk away with **O** or tap **1** to go home. Mr Badger is waiting for now. Talking and boarding come later.

## How do nine sprites make an 80 × 48 picture?

A full rectangle would take fifteen 16 × 16 sprites. The space above the bow is empty, so we only draw the four squares around Mr Badger and five along the hull. The numbers below are positions in the group.

```text
  1 0         pole, face and cap
  2 3         paws and waistcoat
 4 5 6 7 8    boots, hull and glints
```

[The ferry code](ferry.h) uses the square containing Mr Badger’s eye as the anchor. His nose and the pole sit one square to the left, at an offset of −16 pixels. The stern extends another five pixels left, so sprite 4 has an offset of −21. We set these offsets once. Each frame we only move the anchor. The [Next’s unified sprites](https://wiki.specnext.dev/Sprites) keep the other eight parts in place as the camera scrolls and the boat bobs.

The stern enters first. We check its position before reducing the anchor’s screen coordinate to nine bits. Otherwise the boat could reappear every 512 pixels along the lane.

## How can he blink without changing the boat?

[The packer](pack.c) cuts up [the drawing](art.h) and makes one extra version of square 0 with the eye shut. At four bits per pixel the two faces fit in one 256-byte pattern block. Selecting the other half closes the eye for five frames out of every 128.

Pip’s feet change pictures with his face during a stride. Here the other eight sprites have fixed picture numbers. A blink leaves the cap’s far edge, the pole and the whole boat alone.

The ten pictures take 1,280 bytes in [bank 17](ferry.asm), alongside the river tiles. The group uses sprite slots 29–37, pattern blocks 48–52 and palette group 7. The Copper can keep moving the water underneath.

The [JNEXT test](tests/meadow.jds) checks the approach, landing, blink, jump and return at 50 and 60 Hz. It plays the bird call during the approach to check that both audio batches and the ripple updates still finish in time.
