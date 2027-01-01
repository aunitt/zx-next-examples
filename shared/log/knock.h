/* Share the footstep player. Bit 7 already chooses a paw, so use
   bit 6 for wood and leave the stereo position in the low bits. */
enum { KNOCK = 0x40 };
static uint8_t knock_pending;

/* Five ticks of the 50 Hz music clock. A quiet, panned tap, then
   a hollow note that drops a little in pitch as it dies away. */
static const Step knock[] = {
    {1, 490, 29, 9}, {1, 626, 0, 12}, {1, 700, 0, 10},
    {1, 734, 31, 8}, {1, 746, 0, 6}, {0}
};
