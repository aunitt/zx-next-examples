/* One sign beside the trail, behind the fox in sprite priority.
   Index zero is transparent. The wood and arrow reuse the fox palette. */
enum {
    SIGN_SLOT = PARTS + 2, SIGN_PATTERN = P_PATTERN + 1,
    SIGN_SIZE = 32
};

static const char sign_art[] =
    "0000001111000000"
    "0000001441000000"
    "0111111111110000"
    "0144444444441000"
    "0132222522234100"
    "0132222552223410"
    "0132555555222311"
    "0132222552222100"
    "0122222522221000"
    "0111111111110000"
    "0000001231000000"
    "0000001241000000"
    "0000001341000000"
    "0000001241000000"
    "0000671231076000"
    "0006661111666600";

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
