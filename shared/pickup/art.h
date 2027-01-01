/* Transparent zero, then outline, crimson, red, coral, cream,
   green, lime, gold and peach. The same colours light the sparks. */
static const uint8_t fruit_colours[] = {
    0x21, 0x81, 0xe0, 0xe9, 0xff, 0x35, 0xbd, 0xf8, 0xfa
};

#ifdef BANKED_PROPS
#define apple_art (props->apple_art)
#else
static const char apple_art[] = {
#include "apple.inc"
};
#endif

/* A compact cloud, a broken ring and the last few glints. */
#ifdef BANKED_PROPS
#define puff_art (props->puff_art)
#else
static const char puff_art[PUFF_FRAMES][257] = {
#include "puff.inc"
};
#endif
