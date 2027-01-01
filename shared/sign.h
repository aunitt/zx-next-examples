/* One sign beside the trail, behind the fox in sprite priority.
   Index zero is transparent. The wood and arrow reuse the fox palette. */
enum {
    SIGN_SLOT = PARTS + 2, SIGN_PATTERN = P_PATTERN + 1,
    SIGN_SIZE = 32
};

#ifdef BANKED_PROPS
#define sign_art (props->sign_art)
#else
static const char sign_art[] = {
#include "sign.inc"
};
#endif

static void show_sign(int16_t centre)
{
    int16_t left = centre - SIGN_SIZE / 2;
    IO_SPRITE_SLOT = SIGN_SLOT;
    /* Sprite X is nine bits. Negative positions wrap at 512, so a
       sign leaving on the left can still show its rightmost pixels. */
    IO_SPRITE_ATTRIBUTE = (uint8_t)left;
    IO_SPRITE_ATTRIBUTE = (uint8_t)(GROUND - SIGN_SIZE);
    IO_SPRITE_ATTRIBUTE = ((uint16_t)left >> 8) & 1;
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | SIGN_PATTERN;
    IO_SPRITE_ATTRIBUTE = SCALE_2X;
}
